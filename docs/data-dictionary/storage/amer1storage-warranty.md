# Amer1Storage Warranty

The nightly batch picks up open amer1storage warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1storage warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Operations team.
