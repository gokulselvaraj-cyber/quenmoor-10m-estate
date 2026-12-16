<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-renewal-summary: broker renewal once the treaty year rolls over --%>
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
  <c:choose>
    <c:when test="${brokerRenewal.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRenewal.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRenewal.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-renewal.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRenewal.updatedTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRenewal.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRenewal.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRenewal.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-renewal.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRenewal.renewalNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRenewal.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerRenewal.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(brokerRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRenewal.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRenewal.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRenewal.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
