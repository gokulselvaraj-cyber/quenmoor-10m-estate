# Gulf1Offshore Retrocession

Underwriting authority limits apply to the gulf1offshore retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1offshore retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Finance team.
