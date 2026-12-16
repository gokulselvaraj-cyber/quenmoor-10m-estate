# Gulf Broker Renewal

The nightly batch picks up open gulf broker renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf broker renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| created by | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
