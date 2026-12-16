<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-excess-list: inland excess ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Excess" />
</jsp:include>
<div class="qnm-page qnm-inland-excess">
  <h1>Inland Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Remarks</th>
      <th>Broker ref</th>
      <th>Expiry date</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandExcess.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExcess.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandExcess.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandExcess.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-excess.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-excess.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-excess.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-excess.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
