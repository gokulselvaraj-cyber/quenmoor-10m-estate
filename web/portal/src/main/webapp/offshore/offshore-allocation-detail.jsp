<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-allocation-detail: offshore allocation after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Allocation" />
</jsp:include>
<div class="qnm-page qnm-offshore-allocation">
  <h1>Offshore Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Offshore ref</th>
      <th>Remarks</th>
      <th>Lien flag</th>
      <th>Broker ref</th>
      <th>Gross amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreAllocation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${offshoreAllocation.allocationNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-allocation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-allocation.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-allocation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAllocation.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.currencyCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
