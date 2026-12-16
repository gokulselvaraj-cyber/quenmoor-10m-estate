      * ==================================================================
      * COPYBOOK : RETI02L8 - NORDIC INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI02L8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(16).
           05  RETI-LIEN-FLAG             PIC X.
           05  RETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETI-SURVEYOR-REF          PIC X(12).
           05  RETI-PRIORITY              PIC S9(9) COMP.
           05  RETI-TREATY-REF            PIC X(12).
           05  RETI-CURRENCY-CODE         PIC X(3).
           05  RETI-FILLER          PIC X(36).
