# Emea2Cargo Claim

The emea2cargo claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2cargo claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 16 |
| peril code | code | 4 |
| status code | code | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Underwriting team.
