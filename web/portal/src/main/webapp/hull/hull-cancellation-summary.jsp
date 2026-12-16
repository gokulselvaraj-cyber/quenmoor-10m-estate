<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-cancellation-summary: hull cancellation after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Cancellation" />
</jsp:include>
<div class="qnm-page qnm-hull-cancellation">
  <h1>Hull Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Hull ref</th>
      <th>Contact email</th>
      <th>Settlement date</th>
      <th>Port of discharge</th>
      <th>Lien flag</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullCancellation.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(hullCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCancellation.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullCancellation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${hullCancellation.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-cancellation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCancellation.hullRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCancellation.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCancellation.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCancellation.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCancellation.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCancellation.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCancellation.hullRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCancellation.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullCancellation.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-cancellation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
