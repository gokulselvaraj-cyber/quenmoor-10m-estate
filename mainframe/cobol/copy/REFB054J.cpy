      * ==================================================================
      * COPYBOOK : REFB054J - EMEA1BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB054J.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(12).
           05  REFB-APPROVED-FLAG         PIC X.
           05  REFB-EFFECTIVE-DATE        PIC 9(8).
           05  REFB-EFFECTIVE-DATE-R REDEFINES REFB-EFFECTIVE-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-INSURED-NAME          PIC X(60).
           05  REFB-CREATED-BY            PIC X(12).
           05  REFB-CONTACT-EMAIL         PIC X(80).
           05  REFB-REMARKS               PIC X(120).
           05  REFB-SURVEYOR-REF          PIC X(12).
           05  REFB-CANCELLED-FLAG        PIC X.
           05  REFB-VESSEL-NAME           PIC X(40).
           05  REFB-LIEN-FLAG             PIC X.
           05  REFB-LINE-COUNT            PIC S9(9) COMP.
           05  REFB-FILLER          PIC X(35).
