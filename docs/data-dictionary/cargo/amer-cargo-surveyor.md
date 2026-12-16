# Amer Cargo Surveyor

The amer cargo surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer cargo surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Reinsurance team.
