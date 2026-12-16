      * ==================================================================
      * COPYBOOK : INSH04W4 - LEVANT HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH04W4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-CREATED-BY            PIC X(12).
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSH-CREATED-TS            PIC X(26).
           05  INSH-CONTACT-EMAIL         PIC X(80).
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-FILLER          PIC X(20).
