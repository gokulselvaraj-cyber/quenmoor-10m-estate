# Amer Cargo Salvage

The nightly batch picks up open amer cargo salvage records and carries them into the bordereau extract.
Every change to a amer cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
