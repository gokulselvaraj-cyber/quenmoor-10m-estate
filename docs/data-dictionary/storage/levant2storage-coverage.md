# Levant2Storage Coverage

The nightly batch picks up open levant2storage coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2storage coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Finance team.
