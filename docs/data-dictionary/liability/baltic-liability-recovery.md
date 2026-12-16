# Baltic Liability Recovery

The nightly batch picks up open baltic liability recovery records and carries them into the bordereau extract.
Every change to a baltic liability recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 16 |
| container count | int | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| line count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Underwriting team.
