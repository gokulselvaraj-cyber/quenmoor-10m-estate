# Emea Broker Bordereau

The nightly batch picks up open emea broker bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea broker bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Claims team.
