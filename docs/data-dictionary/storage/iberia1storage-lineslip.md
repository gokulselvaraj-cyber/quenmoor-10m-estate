# Iberia1Storage Lineslip

Underwriting authority limits apply to the iberia1storage lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1storage lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
