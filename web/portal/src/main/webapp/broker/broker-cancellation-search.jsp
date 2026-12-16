<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-cancellation-search: broker cancellation ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Cancellation" />
</jsp:include>
<div class="qnm-page qnm-broker-cancellation">
  <h1>Broker Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Broker ref</th>
      <th>Currency code</th>
      <th>Created by</th>
      <th>Lien flag</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerCancellation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cancellation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCancellation.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cancellation.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCancellation.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCancellation.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerCancellation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerCancellation.cancellationNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerCancellation.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCancellation.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
