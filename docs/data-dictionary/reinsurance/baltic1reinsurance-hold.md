# Baltic1Reinsurance Hold

Every change to a baltic1reinsurance hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1reinsurance hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| line count | int | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
