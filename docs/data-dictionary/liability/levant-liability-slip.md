# Levant Liability Slip

Every change to a levant liability slip is written to the audit table with the user id and a timestamp.
The levant liability slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| priority | int | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
