# Amer Hull Audit

Underwriting authority limits apply to the amer hull audit; amounts above the limit go to a referral queue.
The nightly batch picks up open amer hull audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| container count | int | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Claims team.
