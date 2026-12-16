# Baltic1Hull Certificate

Underwriting authority limits apply to the baltic1hull certificate; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1hull certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| status code | code | 3 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| cargo class | code | 4 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
