# Amer1Broker Statement

The nightly batch picks up open amer1broker statement records and carries them into the bordereau extract.
The nightly batch picks up open amer1broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Reinsurance team.
