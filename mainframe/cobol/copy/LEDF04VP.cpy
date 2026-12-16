      * ==================================================================
      * COPYBOOK : LEDF04VP - LEVANT FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF04VP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(12).
           05  LEDF-BROKER-REF            PIC X(14).
           05  LEDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDF-CONTACT-EMAIL         PIC X(80).
           05  LEDF-TREATY-REF            PIC X(12).
           05  LEDF-PERIL-CODE            PIC X(4).
           05  LEDF-PRIORITY              PIC S9(9) COMP.
           05  LEDF-INSURED-NAME          PIC X(60).
           05  LEDF-SURVEYOR-REF          PIC X(12).
           05  LEDF-FILLER          PIC X(29).
