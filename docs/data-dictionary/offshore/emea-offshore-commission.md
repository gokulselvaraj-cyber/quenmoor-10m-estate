# Emea Offshore Commission

The nightly batch picks up open emea offshore commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea offshore commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
