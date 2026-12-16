<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-lineslip-edit: project lineslip once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Lineslip" />
</jsp:include>
<div class="qnm-page qnm-project-lineslip">
  <h1>Project Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Project ref</th>
      <th>Cancelled flag</th>
      <th>Quantity</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectLineslip.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLineslip.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLineslip.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLineslip.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-lineslip.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(projectLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:if test="${projectLineslip.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-lineslip.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLineslip.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLineslip.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
