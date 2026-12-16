# Baltic1Cargo Inspection

The nightly batch picks up open baltic1cargo inspection records and carries them into the bordereau extract.
Every change to a baltic1cargo inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
