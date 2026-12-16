# Amer1Offshore Policy

The nightly batch picks up open amer1offshore policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| line count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Underwriting team.
