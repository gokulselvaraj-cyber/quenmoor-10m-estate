<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-retrocession-search: marine retrocession after the broker amends the slip --%>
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
  <c:if test="${marineRetrocession.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.retrocessionNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineRetrocession.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineRetrocession.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.netAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
