# Emea Broker Hold

The emea broker hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea broker hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
