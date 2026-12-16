# Gulf Cargo Settlement

The nightly batch picks up open gulf cargo settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf cargo settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| quantity | int | 9 |
| priority | int | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
