# Baltic1Project Container

The nightly batch picks up open baltic1project container records and carries them into the bordereau extract.
Every change to a baltic1project container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| priority | int | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
