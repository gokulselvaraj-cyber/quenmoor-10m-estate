# Gulf Inland Inspection

The nightly batch picks up open gulf inland inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf inland inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Underwriting team.
