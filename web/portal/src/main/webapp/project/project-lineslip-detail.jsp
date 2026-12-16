<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-lineslip-detail: project lineslip when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Lineslip" />
</jsp:include>
<div class="qnm-page qnm-project-lineslip">
  <h1>Project Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Project ref</th>
      <th>Cancelled flag</th>
      <th>Quantity</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectLineslip.lineslipNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(projectLineslip.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${projectLineslip.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-lineslip.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectLineslip.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLineslip.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLineslip.brokerRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLineslip.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-lineslip.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLineslip.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectLineslip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLineslip.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLineslip.lineslipNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectLineslip.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-lineslip.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectLineslip.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(projectLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:if test="${projectLineslip.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-lineslip.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(projectLineslip.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectLineslip.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${projectLineslip.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-lineslip.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLineslip.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLineslip.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-lineslip.port-of-discharge.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
