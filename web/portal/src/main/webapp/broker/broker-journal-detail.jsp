<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-journal-detail: broker journal for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Journal" />
</jsp:include>
<div class="qnm-page qnm-broker-journal">
  <h1>Broker Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Broker ref</th>
      <th>Insured name</th>
      <th>Treaty ref</th>
      <th>Gross weight kg</th>
      <th>Lien flag</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerJournal.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-journal.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerJournal.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerJournal.journalNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.journalNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerJournal.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-journal.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="journalNo">Journal no</label>
    <input type="text" id="journalNo" name="journalNo" value="${fn:escapeXml(brokerJournal.journalNo)}" />
    <span class="hint"><fmt:message key="hint.journal-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerJournal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerJournal.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerJournal.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-journal.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerJournal.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerJournal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${brokerJournal.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-journal.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerJournal.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-journal.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
