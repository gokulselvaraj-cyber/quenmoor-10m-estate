# Iberia1Reinsurance Rate

The iberia1reinsurance rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1reinsurance rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| contact email | str | 80 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
