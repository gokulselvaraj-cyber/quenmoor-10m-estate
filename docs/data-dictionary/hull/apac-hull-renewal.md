# Apac Hull Renewal

The nightly batch picks up open apac hull renewal records and carries them into the bordereau extract.
The nightly batch picks up open apac hull renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Reinsurance team.
