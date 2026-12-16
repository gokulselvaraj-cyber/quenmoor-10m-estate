# Apac Broker Route

Underwriting authority limits apply to the apac broker route; amounts above the limit go to a referral queue.
The nightly batch picks up open apac broker route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| line count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
