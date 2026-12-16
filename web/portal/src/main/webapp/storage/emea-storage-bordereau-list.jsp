<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-bordereau-list: emea storage bordereau for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Bordereau" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-bordereau">
  <h1>Emea Storage Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Storage ref</th>
      <th>Settlement date</th>
      <th>Created by</th>
      <th>Effective date</th>
      <th>Voyage ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaStorageBordereau.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageBordereau.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageBordereau.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageBordereau.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-bordereau.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageBordereau.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageBordereau.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageBordereau.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageBordereau.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaStorageBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageBordereau.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageBordereau.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageBordereau.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-bordereau.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageBordereau.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-bordereau.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaStorageBordereau.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaStorageBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageBordereau.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${emeaStorageBordereau.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-bordereau.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaStorageBordereau.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageBordereau.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageBordereau.bordereauNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageBordereau.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-bordereau.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaStorageBordereau.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaStorageBordereau.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageBordereau.storageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageBordereau.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-bordereau.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageBordereau.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageBordereau.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaStorageBordereau.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
