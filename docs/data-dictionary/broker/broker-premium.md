# Broker Premium

The nightly batch picks up open broker premium records and carries them into the bordereau extract.
The nightly batch picks up open broker premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| created by | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
