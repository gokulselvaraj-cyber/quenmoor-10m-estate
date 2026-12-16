# Iberia1Project Policy

The nightly batch picks up open iberia1project policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1project policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Underwriting team.
