def build_profile(first, last, **user_info):
    """Build a dicotionary of an user"""
    user_info['first'] = first
    user_info['last'] = last
    return user_info

ja = build_profile('eter', 'zip', age='27', sex='male', height='69')
print(ja)