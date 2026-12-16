# Amer1Broker Payment

The nightly batch picks up open amer1broker payment records and carries them into the bordereau extract.
The nightly batch picks up open amer1broker payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| line count | int | 5 |
| created ts | ts | 26 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
