# Amer1Hull Binder

Finance reconciles the amer1hull binder totals against the ledger at the end of each period.
The nightly batch picks up open amer1hull binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |
| country code | code | 2 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
