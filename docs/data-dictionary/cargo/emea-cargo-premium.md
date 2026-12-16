# Emea Cargo Premium

Every change to a emea cargo premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea cargo premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Claims team.
