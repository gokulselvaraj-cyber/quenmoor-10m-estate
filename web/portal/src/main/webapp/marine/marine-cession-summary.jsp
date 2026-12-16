<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-cession-summary: marine cession once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Cession" />
</jsp:include>
<div class="qnm-page qnm-marine-cession">
  <h1>Marine Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Created by</th>
      <th>Container count</th>
      <th>Rate pct</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineCession.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-cession.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineCession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${marineCession.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCession.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCession.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.peril-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
