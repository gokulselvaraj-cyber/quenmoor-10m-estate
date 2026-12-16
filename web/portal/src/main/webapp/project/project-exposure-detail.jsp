<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-exposure-detail: project exposure once the treaty year rolls over --%>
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
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(projectExposure.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectExposure.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectExposure.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExposure.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectExposure.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectExposure.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(projectExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <c:if test="${projectExposure.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exposure.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectExposure.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectExposure.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-exposure.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.exposureNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exposure.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectExposure.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${projectExposure.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectExposure.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectExposure.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectExposure.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectExposure.exposureNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExposure.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExposure.approvedFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExposure.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExposure.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exposure.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectExposure.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exposure.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
