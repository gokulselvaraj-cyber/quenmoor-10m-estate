# Baltic Broker Tariff

Every change to a baltic broker tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic broker tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Underwriting team.
