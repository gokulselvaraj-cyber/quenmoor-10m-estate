<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-adjuster-detail: hull adjuster for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Adjuster" />
</jsp:include>
<div class="qnm-page qnm-hull-adjuster">
  <h1>Hull Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Hull ref</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
      <th>Created by</th>
      <th>Broker ref</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullAdjuster.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullAdjuster.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullAdjuster.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullAdjuster.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullAdjuster.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-adjuster.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullAdjuster.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullAdjuster.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-adjuster.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullAdjuster.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAdjuster.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAdjuster.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAdjuster.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-adjuster.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.adjusterNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAdjuster.adjusterNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAdjuster.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(hullAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:if test="${hullAdjuster.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAdjuster.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAdjuster.reserveAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullAdjuster.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullAdjuster.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAdjuster.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullAdjuster.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAdjuster.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${hullAdjuster.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullAdjuster.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullAdjuster.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullAdjuster.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-adjuster.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullAdjuster.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
