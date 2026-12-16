# Baltic Liability Carrier

The nightly batch picks up open baltic liability carrier records and carries them into the bordereau extract.
Every change to a baltic liability carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| priority | int | 3 |

Owner: Finance team.
