# Emea1Hull Peril

Underwriting authority limits apply to the emea1hull peril; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1hull peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| created by | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| line count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Finance team.
