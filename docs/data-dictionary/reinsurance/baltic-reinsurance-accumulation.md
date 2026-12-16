# Baltic Reinsurance Accumulation

Every change to a baltic reinsurance accumulation is written to the audit table with the user id and a timestamp.
The baltic reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Underwriting team.
