<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-vessel-search: project vessel for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Vessel" />
</jsp:include>
<div class="qnm-page qnm-project-vessel">
  <h1>Project Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Project ref</th>
      <th>Surveyor ref</th>
      <th>Priority</th>
      <th>Port of loading</th>
      <th>Quantity</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectVessel.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVessel.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectVessel.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVessel.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVessel.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-vessel.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectVessel.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-vessel.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectVessel.vesselNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${projectVessel.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-vessel.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectVessel.vesselNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVessel.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVessel.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVessel.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-vessel.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${projectVessel.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-vessel.project-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
