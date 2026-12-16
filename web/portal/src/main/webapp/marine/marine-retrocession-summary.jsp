<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-retrocession-summary: marine retrocession before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Retrocession" />
</jsp:include>
<div class="qnm-page qnm-marine-retrocession">
  <h1>Marine Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Marine ref</th>
      <th>Treaty ref</th>
      <th>Insured name</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marineRetrocession.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineRetrocession.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineRetrocession.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.brokerRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineRetrocession.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineRetrocession.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineRetrocession.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineRetrocession.retrocessionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marineRetrocession.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.retrocessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineRetrocession.createdBy == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineRetrocession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${marineRetrocession.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineRetrocession.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineRetrocession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.retrocessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineRetrocession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${marineRetrocession.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
