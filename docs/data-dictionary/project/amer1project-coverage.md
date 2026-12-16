# Amer1Project Coverage

The nightly batch picks up open amer1project coverage records and carries them into the bordereau extract.
Every change to a amer1project coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| peril code | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
