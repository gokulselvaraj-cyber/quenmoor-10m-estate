# Iberia Broker Surveyor

The nightly batch picks up open iberia broker surveyor records and carries them into the bordereau extract.
Every change to a iberia broker surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| status code | code | 3 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
