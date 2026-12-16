# Levant2Broker Treaty

The nightly batch picks up open levant2broker treaty records and carries them into the bordereau extract.
Every change to a levant2broker treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| peril code | code | 4 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
