# Emea1Project Accumulation

Every change to a emea1project accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1project accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| line count | int | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Reinsurance team.
