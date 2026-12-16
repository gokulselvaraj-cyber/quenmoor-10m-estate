      * ==================================================================
      * COPYBOOK : REST014J - APAC TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST014J.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(16).
           05  REST-CREATED-BY            PIC X(12).
           05  REST-VESSEL-NAME           PIC X(40).
           05  REST-INSURED-NAME          PIC X(60).
           05  REST-LIEN-FLAG             PIC X.
           05  REST-APPROVED-FLAG         PIC X.
           05  REST-SURVEYOR-REF          PIC X(12).
           05  REST-CANCELLED-FLAG        PIC X.
           05  REST-FILLER          PIC X(35).
