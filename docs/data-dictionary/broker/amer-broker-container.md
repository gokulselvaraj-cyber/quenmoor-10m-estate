# Amer Broker Container

The amer broker container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer broker container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |
| country code | code | 2 |
| lien flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Underwriting team.
