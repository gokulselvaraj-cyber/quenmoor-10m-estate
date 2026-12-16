# Emea Hull Commission

The nightly batch picks up open emea hull commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea hull commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Operations team.
