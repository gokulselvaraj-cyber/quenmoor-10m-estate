# Apac1Reinsurance Exclusion

The nightly batch picks up open apac1reinsurance exclusion records and carries them into the bordereau extract.
Every change to a apac1reinsurance exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
