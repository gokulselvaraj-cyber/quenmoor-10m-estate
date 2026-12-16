# Emea1Marine Container

The emea1marine container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1marine container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| created by | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
