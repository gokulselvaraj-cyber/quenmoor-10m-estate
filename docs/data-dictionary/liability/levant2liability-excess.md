# Levant2Liability Excess

The nightly batch picks up open levant2liability excess records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2liability excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Finance team.
