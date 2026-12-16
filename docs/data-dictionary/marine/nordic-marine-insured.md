# Nordic Marine Insured

The nightly batch picks up open nordic marine insured records and carries them into the bordereau extract.
The nordic marine insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Reinsurance team.
