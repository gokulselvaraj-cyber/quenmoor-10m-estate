# Levant2Reinsurance Claim

The levant2reinsurance claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2reinsurance claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |
| priority | int | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Underwriting team.
