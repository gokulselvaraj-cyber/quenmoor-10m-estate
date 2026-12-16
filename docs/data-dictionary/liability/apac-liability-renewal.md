# Apac Liability Renewal

Finance reconciles the apac liability renewal totals against the ledger at the end of each period.
The nightly batch picks up open apac liability renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| priority | int | 3 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Claims team.
