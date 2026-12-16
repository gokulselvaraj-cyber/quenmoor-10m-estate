      * ==================================================================
      * COPYBOOK : RATH02NS - NORDIC HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH02NS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(10).
           05  RATH-SURVEYOR-REF          PIC X(12).
           05  RATH-CONTACT-EMAIL         PIC X(80).
           05  RATH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATH-CANCELLED-FLAG        PIC X.
           05  RATH-CREATED-BY            PIC X(12).
           05  RATH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATH-APPROVED-FLAG         PIC X.
           05  RATH-FILLER          PIC X(32).
