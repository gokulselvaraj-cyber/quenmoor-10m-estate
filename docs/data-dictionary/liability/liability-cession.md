# Liability Cession

Underwriting authority limits apply to the liability cession; amounts above the limit go to a referral queue.
The nightly batch picks up open liability cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
