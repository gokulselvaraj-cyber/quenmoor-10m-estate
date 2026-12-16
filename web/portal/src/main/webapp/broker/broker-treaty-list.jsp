<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-treaty-list: broker treaty after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Treaty" />
</jsp:include>
<div class="qnm-page qnm-broker-treaty">
  <h1>Broker Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Broker ref</th>
      <th>Created by</th>
      <th>Surveyor ref</th>
      <th>Created ts</th>
      <th>Line count</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerTreaty.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-treaty.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTreaty.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTreaty.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-treaty.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTreaty.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-treaty.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerTreaty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerTreaty.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTreaty.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-treaty.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(brokerTreaty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${brokerTreaty.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerTreaty.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerTreaty.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerTreaty.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerTreaty.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
