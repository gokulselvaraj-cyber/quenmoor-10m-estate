<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-hold-list: emea hull hold for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Hold" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-hold">
  <h1>Emea Hull Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Hull ref</th>
      <th>Remarks</th>
      <th>Net amount</th>
      <th>Quantity</th>
      <th>Status code</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaHullHold.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullHold.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-hold.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaHullHold.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullHold.holdNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaHullHold.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaHullHold.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullHold.hullRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullHold.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullHold.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-hold.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullHold.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullHold.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullHold.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullHold.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-hold.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullHold.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-hold.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullHold.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-hold.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullHold.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullHold.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullHold.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullHold.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-hold.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(emeaHullHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
