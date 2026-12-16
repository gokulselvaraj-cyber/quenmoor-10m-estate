<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-adjuster-search: offshore adjuster for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Adjuster" />
</jsp:include>
<div class="qnm-page qnm-offshore-adjuster">
  <h1>Offshore Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Offshore ref</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Cargo class</th>
      <th>Created ts</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreAdjuster.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAdjuster.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAdjuster.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-adjuster.priority.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAdjuster.adjusterNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreAdjuster.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreAdjuster.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAdjuster.adjusterNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAdjuster.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAdjuster.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-adjuster.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAdjuster.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreAdjuster.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAdjuster.adjusterNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAdjuster.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAdjuster.offshoreRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
