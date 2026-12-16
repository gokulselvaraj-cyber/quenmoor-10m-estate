<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-renewal-edit: marine renewal after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Renewal" />
</jsp:include>
<div class="qnm-page qnm-marine-renewal">
  <h1>Marine Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Marine ref</th>
      <th>Created ts</th>
      <th>Gross amount</th>
      <th>Broker ref</th>
      <th>Lien flag</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineRenewal.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRenewal.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineRenewal.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-renewal.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marineRenewal.renewalNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineRenewal.renewalNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRenewal.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRenewal.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineRenewal.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-renewal.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
