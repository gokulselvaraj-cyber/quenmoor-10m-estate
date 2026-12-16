# Nordic1Liability Reconciliation

Every change to a nordic1liability reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1liability reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
