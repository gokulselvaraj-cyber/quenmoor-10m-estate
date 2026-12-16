# Levant2Hull Hold

The nightly batch picks up open levant2hull hold records and carries them into the bordereau extract.
Every change to a levant2hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| container count | int | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
