<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-renewal-detail: broker renewal for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Renewal" />
</jsp:include>
<div class="qnm-page qnm-broker-renewal">
  <h1>Broker Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Broker ref</th>
      <th>Country code</th>
      <th>Deductible amount</th>
      <th>Peril code</th>
      <th>Remarks</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerRenewal.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-renewal.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRenewal.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-renewal.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRenewal.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-renewal.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerRenewal.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${brokerRenewal.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-renewal.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerRenewal.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerRenewal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-renewal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRenewal.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-renewal.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRenewal.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRenewal.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
