# Apac1Offshore Peril

The nightly batch picks up open apac1offshore peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1offshore peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 10 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |

Owner: Claims team.
