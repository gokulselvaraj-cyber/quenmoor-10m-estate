# Apac1Broker Document

The nightly batch picks up open apac1broker document records and carries them into the bordereau extract.
The nightly batch picks up open apac1broker document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| contact email | str | 80 |
| currency code | code | 3 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| country code | code | 2 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Claims team.
