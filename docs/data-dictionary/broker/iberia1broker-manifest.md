# Iberia1Broker Manifest

The iberia1broker manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1broker manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Underwriting team.
