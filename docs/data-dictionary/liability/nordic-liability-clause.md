# Nordic Liability Clause

The nightly batch picks up open nordic liability clause records and carries them into the bordereau extract.
The nightly batch picks up open nordic liability clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| contact email | str | 80 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| priority | int | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Claims team.
