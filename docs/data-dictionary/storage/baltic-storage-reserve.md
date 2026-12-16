# Baltic Storage Reserve

Every change to a baltic storage reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic storage reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |

Owner: Reinsurance team.
