# Emea1Storage Deductible

The emea1storage deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1storage deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| peril code | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
