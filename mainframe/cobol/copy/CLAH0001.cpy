      * ==================================================================
      * COPYBOOK : CLAH0001 - HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH0001.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(16).
           05  CLAH-PERIL-CODE            PIC X(4).
           05  CLAH-CONTACT-EMAIL         PIC X(80).
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-LINE-COUNT            PIC S9(9) COMP.
           05  CLAH-VOYAGE-REF            PIC X(16).
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-APPROVED-FLAG         PIC X.
           05  CLAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAH-CURRENCY-CODE         PIC X(3).
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-BROKER-REF            PIC X(14).
           05  CLAH-FILLER          PIC X(17).
