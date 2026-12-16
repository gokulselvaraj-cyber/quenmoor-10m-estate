# Levant Project Renewal

The nightly batch picks up open levant project renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant project renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| container count | int | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Claims team.
