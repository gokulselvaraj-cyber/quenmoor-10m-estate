      * ==================================================================
      * COPYBOOK : JOUL057E - EMEA1LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL057E.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(10).
           05  JOUL-APPROVED-FLAG         PIC X.
           05  JOUL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUL-TREATY-REF            PIC X(12).
           05  JOUL-CONTACT-EMAIL         PIC X(80).
           05  JOUL-SURVEYOR-REF          PIC X(12).
           05  JOUL-BROKER-REF            PIC X(14).
           05  JOUL-VESSEL-NAME           PIC X(40).
           05  JOUL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUL-CREATED-TS            PIC X(26).
           05  JOUL-FILLER          PIC X(18).
