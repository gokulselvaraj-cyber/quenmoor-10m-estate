# Iberia Reinsurance Settlement

The iberia reinsurance settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia reinsurance settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
