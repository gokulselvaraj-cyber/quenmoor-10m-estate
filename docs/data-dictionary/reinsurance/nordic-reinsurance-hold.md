# Nordic Reinsurance Hold

The nightly batch picks up open nordic reinsurance hold records and carries them into the bordereau extract.
The nightly batch picks up open nordic reinsurance hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of loading | str | 5 |
| remarks | str | 120 |
| line count | int | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
