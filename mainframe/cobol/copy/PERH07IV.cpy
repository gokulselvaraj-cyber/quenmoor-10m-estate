      * ==================================================================
      * COPYBOOK : PERH07IV - IBERIA1HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH07IV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(12).
           05  PERH-SURVEYOR-REF          PIC X(12).
           05  PERH-CONTACT-EMAIL         PIC X(80).
           05  PERH-LIEN-FLAG             PIC X.
           05  PERH-VOYAGE-REF            PIC X(16).
           05  PERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERH-BROKER-REF            PIC X(14).
           05  PERH-EFFECTIVE-DATE        PIC 9(8).
           05  PERH-EFFECTIVE-DATE-R REDEFINES PERH-EFFECTIVE-DATE.
               10  PERH-YYYY  PIC 9(4).
               10  PERH-MM    PIC 99.
               10  PERH-DD    PIC 99.
           05  PERH-CREATED-BY            PIC X(12).
           05  PERH-CANCELLED-FLAG        PIC X.
           05  PERH-APPROVED-FLAG         PIC X.
           05  PERH-SETTLEMENT-DATE       PIC 9(8).
           05  PERH-SETTLEMENT-DATE-R REDEFINES PERH-SETTLEMENT-DATE.
               10  PERH-YYYY  PIC 9(4).
               10  PERH-MM    PIC 99.
               10  PERH-DD    PIC 99.
           05  PERH-FILLER          PIC X(23).
