# Levant Fleet Premium

The nightly batch picks up open levant fleet premium records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant fleet premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 10 |
| net amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
