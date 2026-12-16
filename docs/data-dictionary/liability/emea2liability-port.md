# Emea2Liability Port

The nightly batch picks up open emea2liability port records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2liability port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| country code | code | 2 |
| effective date | date | 8 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Operations team.
