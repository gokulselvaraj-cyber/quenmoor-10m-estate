# Gulf Offshore Retrocession

Every change to a gulf offshore retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf offshore retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| settlement date | date | 8 |

Owner: Operations team.
