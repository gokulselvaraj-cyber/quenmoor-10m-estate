<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-hold-edit: liability hold once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Hold" />
</jsp:include>
<div class="qnm-page qnm-liability-hold">
  <h1>Liability Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Liability ref</th>
      <th>Lien flag</th>
      <th>Priority</th>
      <th>Updated ts</th>
      <th>Surveyor ref</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityHold.holdNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityHold.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.liabilityRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-hold.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityHold.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityHold.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.liabilityRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityHold.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(liabilityHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
  <c:if test="${liabilityHold.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-hold.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityHold.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
