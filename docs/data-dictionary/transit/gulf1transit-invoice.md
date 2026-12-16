# Gulf1Transit Invoice

The gulf1transit invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1transit invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
