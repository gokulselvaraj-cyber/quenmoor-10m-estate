<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-port-summary: liability port for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Port" />
</jsp:include>
<div class="qnm-page qnm-liability-port">
  <h1>Liability Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Liability ref</th>
      <th>Created ts</th>
      <th>Quantity</th>
      <th>Effective date</th>
      <th>Created by</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(liabilityPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${liabilityPort.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-port.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPort.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-port.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityPort.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityPort.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityPort.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPort.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPort.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityPort.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPort.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(liabilityPort.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPort.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPort.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPort.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-port.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPort.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-port.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPort.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPort.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityPort.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPort.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPort.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-port.liability-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
