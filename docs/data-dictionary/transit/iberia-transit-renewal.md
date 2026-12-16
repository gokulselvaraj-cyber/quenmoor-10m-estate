# Iberia Transit Renewal

Underwriting authority limits apply to the iberia transit renewal; amounts above the limit go to a referral queue.
The iberia transit renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| port of loading | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Claims team.
