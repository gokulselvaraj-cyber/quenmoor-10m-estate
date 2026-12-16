# Baltic Broker Manifest

Every change to a baltic broker manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic broker manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Underwriting team.
