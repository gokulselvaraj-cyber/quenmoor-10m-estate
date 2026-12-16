# Levant2Reinsurance Premium

Underwriting authority limits apply to the levant2reinsurance premium; amounts above the limit go to a referral queue.
The levant2reinsurance premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Finance team.
