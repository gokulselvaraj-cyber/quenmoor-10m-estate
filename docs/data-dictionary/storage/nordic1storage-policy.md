# Nordic1Storage Policy

Every change to a nordic1storage policy is written to the audit table with the user id and a timestamp.
The nordic1storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 10 |
| contact email | str | 80 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Underwriting team.
