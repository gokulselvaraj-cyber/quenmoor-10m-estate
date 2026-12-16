<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-exposure-list: project exposure for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Exposure" />
</jsp:include>
<div class="qnm-page qnm-project-exposure">
  <h1>Project Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Project ref</th>
      <th>Gross weight kg</th>
      <th>Currency code</th>
      <th>Broker ref</th>
      <th>Status code</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectExposure.currencyCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(projectExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectExposure.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectExposure.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.exposureNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExposure.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(projectExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <c:if test="${projectExposure.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectExposure.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectExposure.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectExposure.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${projectExposure.projectRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectExposure.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${projectExposure.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExposure.projectRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectExposure.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${projectExposure.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exposure.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
