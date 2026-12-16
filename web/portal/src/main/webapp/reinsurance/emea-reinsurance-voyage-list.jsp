<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-voyage-list: emea reinsurance voyage after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Voyage" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-voyage">
  <h1>Emea Reinsurance Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Reinsurance ref</th>
      <th>Peril code</th>
      <th>Status code</th>
      <th>Vessel name</th>
      <th>Created ts</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaReinsuranceVoyage.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaReinsuranceVoyage.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaReinsuranceVoyage.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaReinsuranceVoyage.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceVoyage.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceVoyage.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(emeaReinsuranceVoyage.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaReinsuranceVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceVoyage.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceVoyage.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceVoyage.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceVoyage.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceVoyage.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(emeaReinsuranceVoyage.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${emeaReinsuranceVoyage.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-voyage.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceVoyage.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceVoyage.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceVoyage.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
