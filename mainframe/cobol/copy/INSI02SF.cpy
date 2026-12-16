      * ==================================================================
      * COPYBOOK : INSI02SF - IBERIA INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI02SF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-FILLER          PIC X(31).
