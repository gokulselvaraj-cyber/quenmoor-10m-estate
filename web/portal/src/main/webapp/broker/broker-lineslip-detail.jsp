<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-lineslip-detail: broker lineslip once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Lineslip" />
</jsp:include>
<div class="qnm-page qnm-broker-lineslip">
  <h1>Broker Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Broker ref</th>
      <th>Voyage ref</th>
      <th>Updated ts</th>
      <th>Country code</th>
      <th>Container count</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerLineslip.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-lineslip.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLineslip.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLineslip.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLineslip.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-lineslip.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLineslip.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-lineslip.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLineslip.lineslipNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerLineslip.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerLineslip.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-lineslip.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLineslip.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLineslip.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLineslip.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-lineslip.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
