# Levant Broker Hold

The nightly batch picks up open levant broker hold records and carries them into the bordereau extract.
The levant broker hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
