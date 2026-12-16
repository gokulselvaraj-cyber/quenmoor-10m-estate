# Levant2Offshore Audit

The nightly batch picks up open levant2offshore audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Claims team.
