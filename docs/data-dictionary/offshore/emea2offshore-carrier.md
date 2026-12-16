# Emea2Offshore Carrier

Finance reconciles the emea2offshore carrier totals against the ledger at the end of each period.
The nightly batch picks up open emea2offshore carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| currency code | code | 3 |
| net amount | dec | 15 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |

Owner: Claims team.
