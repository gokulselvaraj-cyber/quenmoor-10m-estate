# Amer Offshore Depot

The nightly batch picks up open amer offshore depot records and carries them into the bordereau extract.
Every change to a amer offshore depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
