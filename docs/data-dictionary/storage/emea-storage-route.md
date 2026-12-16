# Emea Storage Route

The nightly batch picks up open emea storage route records and carries them into the bordereau extract.
Every change to a emea storage route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Reinsurance team.
