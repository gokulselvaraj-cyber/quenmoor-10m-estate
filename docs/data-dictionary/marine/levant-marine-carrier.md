# Levant Marine Carrier

The nightly batch picks up open levant marine carrier records and carries them into the bordereau extract.
Finance reconciles the levant marine carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Underwriting team.
