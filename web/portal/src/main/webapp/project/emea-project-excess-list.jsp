<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-excess-list: emea project excess for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Excess" />
</jsp:include>
<div class="qnm-page qnm-emea-project-excess">
  <h1>Emea Project Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Project ref</th>
      <th>Vessel name</th>
      <th>Deductible amount</th>
      <th>Lien flag</th>
      <th>Cancelled flag</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaProjectExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaProjectExcess.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-excess.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectExcess.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectExcess.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectExcess.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-excess.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectExcess.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-excess.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectExcess.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-excess.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectExcess.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectExcess.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-excess.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectExcess.approvedFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectExcess.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaProjectExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaProjectExcess.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaProjectExcess.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-excess.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectExcess.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-excess.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
