# Gulf1Marine Vessel

The nightly batch picks up open gulf1marine vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1marine vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Underwriting team.
