# Apac1Project Statement

The nightly batch picks up open apac1project statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1project statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 10 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
