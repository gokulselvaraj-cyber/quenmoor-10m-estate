# Emea2Storage Condition

Every change to a emea2storage condition is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2storage condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
