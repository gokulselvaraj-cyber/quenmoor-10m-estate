# Inland Exclusion

Every change to a inland exclusion is written to the audit table with the user id and a timestamp.
The inland exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| country code | code | 2 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
