# Levant Reinsurance Carrier

The levant reinsurance carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |

Owner: Claims team.
