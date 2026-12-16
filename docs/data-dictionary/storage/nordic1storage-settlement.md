# Nordic1Storage Settlement

The nightly batch picks up open nordic1storage settlement records and carries them into the bordereau extract.
Every change to a nordic1storage settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Reinsurance team.
