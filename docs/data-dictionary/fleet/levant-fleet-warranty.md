# Levant Fleet Warranty

Finance reconciles the levant fleet warranty totals against the ledger at the end of each period.
The nightly batch picks up open levant fleet warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Claims team.
